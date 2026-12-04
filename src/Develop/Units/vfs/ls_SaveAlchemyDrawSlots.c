


#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

extern int ahm_DrawSlotYCursor;
extern int ahm_DrawSlotYStep;
extern int ahm_DrawSlotXCursor;
extern int ahm_DrawSlotXStep;
extern int ahm_PlayerPrototypeDrawIdx;
extern int ahm_AlchemyRngSeed;
extern ALCHEMY_DRAW_SLOT ahm_DrawSlots[3];

unsigned int __cdecl vfs_fwrite(void* p, int size, int n, void* file);

/* ADDRESS: GOLDDE 0x004da180 */
int __cdecl ls_SaveAlchemyDrawSlots(void* file)
{
	int i;

	if (vfs_fwrite(&ahm_DrawSlotYCursor, 4, 1, file) <= 0)
		return 0;
	if (vfs_fwrite(&ahm_DrawSlotYStep, 4, 1, file) <= 0)
		return 0;
	if (vfs_fwrite(&ahm_DrawSlotXCursor, 4, 1, file) <= 0)
		return 0;
	if (vfs_fwrite(&ahm_DrawSlotXStep, 4, 1, file) <= 0)
		return 0;
	if (vfs_fwrite(&ahm_PlayerPrototypeDrawIdx, 4, 1, file) <= 0)
		return 0;
	if (vfs_fwrite(&ahm_AlchemyRngSeed, 2, 1, file) <= 0)
		return 0;
	for (i = 0; i < 3; i++) {
		if (vfs_fwrite(&ahm_DrawSlots[i].active, 4, 1, file) <= 0)
			return 0;
		if (vfs_fwrite(&ahm_DrawSlots[i].y, 4, 1, file) <= 0)
			return 0;
		if (vfs_fwrite(&ahm_DrawSlots[i].x, 4, 1, file) <= 0)
			return 0;
		if (vfs_fwrite(&ahm_DrawSlots[i].v.b, 1, 1, file) <= 0)
			return 0;
		if (vfs_fwrite(&ahm_DrawSlots[i].v.c, 1, 1, file) <= 0)
			return 0;
		if (vfs_fwrite(&ahm_DrawSlots[i].v.d, 1, 1, file) <= 0)
			return 0;
		if (vfs_fwrite(&ahm_DrawSlots[i].v.e, 1, 1, file) <= 0)
			return 0;
		if (vfs_fwrite(&ahm_DrawSlots[i].v.k, 1, 1, file) <= 0)
			return 0;
		if (vfs_fwrite(&ahm_DrawSlots[i].v.f, 4, 1, file) <= 0)
			return 0;
	}
	return 1;
}
