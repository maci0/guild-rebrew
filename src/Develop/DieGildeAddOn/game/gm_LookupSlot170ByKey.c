/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Slot170_7731b8 gm_CannonTowers[8];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004dc0a0 */
/* ADDRESS: GOLDDE 0x004eded0 */
int gm_LookupSlot170ByKey(int selectedKey)
{
	int i;
	int a;

	if (selectedKey == -1) {
		return 0;
	}
	i = 0;
	a = (int) gm_CannonTowers;
	do {
		if (*(int*) a == selectedKey) {
			return (int) (((char*) gm_CannonTowers) + i * 368);
		}
		a += 0x170;
		i++;
	} while (a < (int) &cm_LastCrimeId);
	return 0;
}
