/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void io_FormatTextBuffer(void*, int, int);

/* ADDRESS: GOLDDETL 0x004e3520 */
/* ADDRESS: GOLDDE 0x004f5350 */
int gm_HandleDuelChallengeCommand(void* entity, void* params)
{
	int mode;

	mode = *(int*) params;
	if (mode == 3 || mode == 1) {
		if (*(unsigned char*) ((char*) entity + 0xd) >= 3 && (*(int*) ((char*) entity + 0x1c8) & 0x400) == 0) {
			if (mode == 3) {
				gm_RunDuelChallengeAction(entity, params);
				return 2;
			}
			if (mode == 1 && *((char*) entity + 2) == 6) {
				io_FormatTextBuffer((char*) params + 0x14, (int) "%s", 0x1d65);
			}
			return 2;
		}
	}
	return 1;
}
