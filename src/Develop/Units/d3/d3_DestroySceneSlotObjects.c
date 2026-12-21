/* clang-format off */
#include "Develop/Units/d3/d3_object.h"



#include "Develop/client_types.h"
/* clang-format on */
typedef Slot170_7731b8 Slot170;
/* SIZE 0x170 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern Slot170_7731b8 gm_CannonTowers[8];

void d3_SelectSceneContext(int, int);

/* ADDRESS: GOLDDETL 0x004dc040 */
/* ADDRESS: GOLDDE 0x004ede70 */
void d3_DestroySceneSlotObjects(void)
{
	int save;
	int i;
	int j;

	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 3; j++) {
			if (gm_CannonTowers[i].h[j] != 0) {
				d3_DestroyObject((D3_OBJECT*) (gm_CannonTowers[i].h[j]));
				gm_CannonTowers[i].h[j] = 0;
			}
		}
	}
	d3_SelectSceneContext(save, 1);
}
