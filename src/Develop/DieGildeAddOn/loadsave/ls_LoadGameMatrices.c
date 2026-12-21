#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_matrices.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLD 0x0051f680 */
/* ADDRESS: GOLDTL 0x00524610 */
/* ADDRESS: GOLDDETL 0x0050d8e0 */
/* ADDRESS: GOLDDE 0x0051f650 */
int ls_LoadGameMatrices(void* stream)
{
	int matrixExtent;
	int columnIndex;
	int rowIndex;

	if (ls_SaveVersion < 0x1003a) {
		matrixExtent = 0x100;
	}
	else {
		matrixExtent = ls_SaveVersion < 0x10042 ? 0x200 : 0x300;
	}
	for (rowIndex = 0; rowIndex < matrixExtent; rowIndex++) {
		for (columnIndex = 0; columnIndex < matrixExtent; columnIndex++) {
			if (ls_ReadVfsDataChecked(&gm_EntityRelationMatrix[rowIndex][columnIndex], 1, 1, stream) == 0) {
				return 0;
			}
		}
	}
	if (ls_SaveVersion >= 0x10036) {
		for (rowIndex = 0; rowIndex < matrixExtent; rowIndex++) {
			for (columnIndex = 0; columnIndex < matrixExtent; columnIndex++) {
				if (ls_ReadVfsDataChecked(&gm_RelationDeltaMatrix[rowIndex][columnIndex], 1, 1, stream) == 0) {
					return 0;
				}
			}
		}
	}
	return 1;
}
