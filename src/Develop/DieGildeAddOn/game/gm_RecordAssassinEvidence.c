/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
float gm_RandomFloat01(void);
void gm_TryRecordCrime(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x0055d7b0 */
/* ADDRESS: GOLDDE 0x0056f1b0 */
int gm_RecordAssassinEvidence(char* a, ENTITY_SLOT* b, int c)
{
	int k;
	float fa;
	float fb;
	int id;

	k = gm_FindMatchingLawEntry(c);
	if (k >= 0) {
		fa = gm_GetEntitySkill(a, 4);
		fb = gm_GetEntitySkill((char*) b, 4);
		if (gm_RandomFloat01() + (fa - fb * 0.5f) >= 1.0f) {
			if (b->current_building.p != 0) {
				id = *(int*) (b->current_building.p + 1);
			}
			else if (b->home_building.p != 0) {
				id = *(int*) (b->home_building.p + 1);
			}
			else {
				id = -1;
			}
			gm_TryRecordCrime(k, 1, b->entity_id.s32, ((ENTITY_SLOT*) a)->entity_id.s32, id);
			return 1;
		}
	}
	return 0;
}
