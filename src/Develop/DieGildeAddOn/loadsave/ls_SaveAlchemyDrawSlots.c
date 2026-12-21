#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

extern int ahm_DrawSlotYCursor;
extern int ahm_DrawSlotYStep;
extern int ahm_DrawSlotXCursor;
extern int ahm_DrawSlotXStep;
extern int ahm_PlayerPrototypeDrawIdx;
extern int ahm_AlchemyRngSeed;

unsigned int vfs_fwrite(void* p, int size, int n, void* file);

/* ADDRESS: GOLDDETL 0x004da180 */
/* ADDRESS: GOLDDE 0x004ebfb0 */
int ls_SaveAlchemyDrawSlots(void* file)
{
	int i;

	if (vfs_fwrite(&ahm_DrawSlotYCursor, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&ahm_DrawSlotYStep, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&ahm_DrawSlotXCursor, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&ahm_DrawSlotXStep, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&ahm_PlayerPrototypeDrawIdx, 4, 1, file) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&ahm_AlchemyRngSeed, 2, 1, file) <= 0) {
		return 0;
	}
	for (i = 0; i < 3; i++) {
		if (vfs_fwrite(&ahm_DrawSlots[i].is_active, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].screen_y, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].screen_x, 4, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].player_prototype.essence_0, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].player_prototype.essence_1, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].player_prototype.essence_2, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].player_prototype.essence_3, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].player_prototype.alchemist_kind, 1, 1, file) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&ahm_DrawSlots[i].player_prototype.recipe_object_id, 4, 1, file) <= 0) {
			return 0;
		}
	}
	return 1;
}
