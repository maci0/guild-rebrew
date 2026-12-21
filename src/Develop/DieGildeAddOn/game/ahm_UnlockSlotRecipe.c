/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/alchemy_command_tags.h"
/* clang-format on */
typedef struct {
	int tag;
	int id;
	int x8;
	int xc;
	int x10;
	int x14;
} Msg18;
/* SIZE 0x18 */

int ahm_CheckFlag(char* p);
int ahm_HasRecipeSlotCapacity(char* p);
int cm_RequestAhmCommand(Msg18* m);

/* ADDRESS: GOLDDETL 0x004dac70 */
/* ADDRESS: GOLDDE 0x004ecaa0 */
int ahm_UnlockSlotRecipe(char* p, int id)
{
	Msg18 m;
	int* q;

	if (!ahm_CheckFlag(p)) {
		return -1;
	}
	if (!ahm_HasRecipeSlotCapacity(p)) {
		return -1;
	}
	q = ahm_FindRecipePrototypeByKey(id);
	if (q == 0) {
		return -1;
	}
	memset(&m, 0, sizeof(m));
	m.tag = ahm_ALLOCATE_ENTITY_SLOT;
	m.id = ((ENTITY_SLOT*) p)->entity_id.s32;
	m.x8 = q[0];
	m.x10 = q[2];
	return cm_RequestAhmCommand(&m);
}
