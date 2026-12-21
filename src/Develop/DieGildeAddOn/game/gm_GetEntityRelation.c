/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_matrices.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0050c520 */
/* ADDRESS: GOLDTL 0x0050f950 */
/* ADDRESS: GOLDDETL 0x004fa690 */
/* ADDRESS: GOLDDE 0x0050c520 */
int gm_GetEntityRelation(int row, int column)
{
	if (row == column) {
		return 0x7f;
	}
	return (signed char) *(((char*) gm_EntityRelationMatrix) + row * 768 + column);
}
