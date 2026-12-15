#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
extern volatile int gm_GameTicks;
/* Load the eight 0x170-byte render-object records from a save stream.  Older
   versions (before 0x10055) carry no rotation block, so the two rotation
   floats are forced to 1.0f. */
extern int d2_ActiveCannonUiState[8];
typedef struct {
	char b[0x38];
} Set;
extern Set gm_CannonTowerSlotStates[8];
extern char gm_CannonTowers[];
void gm_NotifyDomizilCallback(void);
#define ADDR_9A9200 ((int) &d2_ActiveCannonUiState[0])
#define ADDR_9A9204 ((int) &d2_ActiveCannonUiState[1])
#define ADDR_9A9208 ((int) &d2_ActiveCannonUiState[2])
#define ADDR_9A9214 ((int) &d2_ActiveCannonUiState[5])
#define ADDR_9A9218 ((int) &d2_ActiveCannonUiState[6])
#define ADDR_9A921C ((int) &d2_ActiveCannonUiState[7])
#define ADDR_772FF8 ((int) gm_CannonTowerSlotStates)
#define ADDR_7731B8 ((int) gm_CannonTowers)
#define ADDR_4EF250 ((unsigned int) gm_NotifyDomizilCallback)
/* ADDRESS: GOLD 0x004ed910 */
/* ADDRESS: GOLDTL 0x004ef770 */
/* ADDRESS: GOLDDE 0x004dbae0 */
int ls_LoadRenderSlots(void* saveStream, int saveVersion)
{
	int towerIndex;

	if (!ls_ReadVfsDataChecked(gm_CannonLastUpdateTime, 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((gm_CannonLastUpdateTime + 0x4), 2, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((gm_CannonLastUpdateTime + 0x6), 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((gm_CannonLastUpdateTime + 0xa), 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ADDR_9A9200, 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ADDR_9A9204, 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ADDR_9A9208, 0xc, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ADDR_9A9214, 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ADDR_9A9218, 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ADDR_9A921C, 4, 1, saveStream)) {
		return 0;
	}
	for (towerIndex = 0; towerIndex < 8; towerIndex++) {
		char* renderObjectRecord = (char*) ADDR_7731B8 + towerIndex * 0x170;
		char* towerSlotState = (char*) ADDR_772FF8 + towerIndex * 0x38;

		if (!ls_ReadVfsDataChecked(renderObjectRecord, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 8), 4, 1, saveStream)) {
			return 0;
		}
		if (saveVersion >= 0x10055) {
			if (!ls_ReadVfsDataChecked((renderObjectRecord + 0xc), 4, 1, saveStream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x10), 4, 1, saveStream)) {
				return 0;
			}
		}
		else {
			*(unsigned int*) (renderObjectRecord + 0x10) = 0x3f800000;
			*(unsigned int*) (renderObjectRecord + 0xc) = 0x3f800000;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x14), 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x18), 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x28), 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x38), 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x58), 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x68), 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x6c), 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x70), 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x74), 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x7c), 4, 1, saveStream)) {
			return 0;
		}
		*(unsigned int*) (renderObjectRecord + 0x78) = gm_GameTicks;
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x80), 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x90), 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0xa0), 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0xc0), 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0xd0), 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0xd4), 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0xd8), 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0xdc), 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0xe4), 4, 1, saveStream)) {
			return 0;
		}
		*(unsigned int*) (renderObjectRecord + 0xe0) = gm_GameTicks;
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0xe8), 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0xf8), 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x108), 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x128), 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x138), 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x13c), 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x140), 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x144), 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x14c), 4, 1, saveStream)) {
			return 0;
		}
		*(unsigned int*) (renderObjectRecord + 0x148) = gm_GameTicks;
		if (!ls_ReadVfsDataChecked((renderObjectRecord + 0x150), 0xc, 1, saveStream)) {
			return 0;
		}
		*(int*) (renderObjectRecord + 0x16c) = (int) towerSlotState;
		*(unsigned int*) (renderObjectRecord + 0x168) = ADDR_4EF250;
	}
	return 1;
}
