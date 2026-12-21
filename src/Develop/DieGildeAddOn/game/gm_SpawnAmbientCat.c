#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

extern char str_katze_KATZE[];

#include "Develop/DieGildeAddOn/game/ch_motion.h"
void ch_CreateAction(char*, int, int);

/* ADDRESS: GOLDDETL 0x004aa130 */
/* ADDRESS: GOLDDE 0x004bbcd0 */
void gm_SpawnAmbientCat(AMBIENT_ANIMAL_SLOT* s)
{
	float v[4];

	if (gm_PickRandomBuildingPoint(v) == 0) {
		return;
	}
	s->objekt = ch_CreateAtPosition(str_katze_KATZE, v);
	if (s->objekt == 0) {
		return;
	}
	*(float*) (s->objekt + 0x1a0) = 1.0f;
	s->pos[0] = v[0];
	s->pos[1] = v[1];
	s->pos[2] = v[2];
	s->kind = 1;
	*(int*) (s->objekt + 4) = 2;
	(*(D3_OBJECT**) (s->objekt + 0x34))->pick_mask = 0;
	ch_CreateAction(s->objekt, 0x38, 1);
}
