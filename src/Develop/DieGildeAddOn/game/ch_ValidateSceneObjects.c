/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d3_TraverseSceneNoop(void);

/* ADDRESS: GOLDTL 0x0042e400 */
int ch_ValidateSceneObjects(void)
{
	ch_ValidateObjectTables();
	return d3_TraverseSceneNoop();
}
