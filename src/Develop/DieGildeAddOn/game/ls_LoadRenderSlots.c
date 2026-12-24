#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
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

typedef struct {
	float vec_0[4];
	float vec_10[4];
	float vec_20[4];
	float position[4];
	float vec_40[4];
	float f_50;
	float f_54;
	float f_58;
	int state;
	int ticks;
	int steps;
} RenderSlotEntry;

typedef struct {
	int id;
	int flags;
	float s[3];
	int mode;
	RenderSlotEntry entry[3];
	int active[3];
	int objects[3];
	void* fn;
	void* ctx;
} RenderSlot;

/* ADDRESS: GOLD 0x004ed910 */
/* ADDRESS: GOLDTL 0x004ef770 */
/* ADDRESS: GOLDDETL 0x004dbae0 */
/* ADDRESS: GOLDDE 0x004ed910 */
int ls_LoadRenderSlots(void* saveStream, int saveVersion)
{
	int i;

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
	if (!ls_ReadVfsDataChecked((void*) ((int) &d2_ActiveCannonUiState[0]), 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &d2_ActiveCannonUiState[1]), 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &d2_ActiveCannonUiState[2]), 0xc, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &d2_ActiveCannonUiState[5]), 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &d2_ActiveCannonUiState[6]), 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &d2_ActiveCannonUiState[7]), 4, 1, saveStream)) {
		return 0;
	}
	for (i = 0; i < 8; i++) {
		RenderSlot* slot = &((RenderSlot*) gm_CannonTowers)[i];
		RenderSlotEntry* entry = slot->entry;

		if (!ls_ReadVfsDataChecked(&slot->id, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&slot->s[0], 4, 1, saveStream)) {
			return 0;
		}
		if (saveVersion >= 0x10055) {
			if (!ls_ReadVfsDataChecked(&slot->s[1], 4, 1, saveStream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&slot->s[2], 4, 1, saveStream)) {
				return 0;
			}
		}
		else {
			slot->s[1] = 1.0f;
			slot->s[2] = 1.0f;
		}
		if (!ls_ReadVfsDataChecked(&slot->mode, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry->vec_0, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry->vec_10, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry->vec_20, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry->vec_40, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry->f_50, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry->f_54, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry->f_58, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry->state, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry->steps, 4, 1, saveStream)) {
			return 0;
		}
		entry->ticks = gm_GameTicks;
		if (!ls_ReadVfsDataChecked(entry[1].vec_0, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry[1].vec_10, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry[1].vec_20, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry[1].vec_40, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[1].f_50, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[1].f_54, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[1].f_58, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[1].state, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[1].steps, 4, 1, saveStream)) {
			return 0;
		}
		entry[1].ticks = gm_GameTicks;
		if (!ls_ReadVfsDataChecked(entry[2].vec_0, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry[2].vec_10, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry[2].vec_20, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry[2].vec_40, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[2].f_50, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[2].f_54, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[2].f_58, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[2].state, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[2].steps, 4, 1, saveStream)) {
			return 0;
		}
		entry[2].ticks = gm_GameTicks;
		if (!ls_ReadVfsDataChecked(slot->active, 0xc, 1, saveStream)) {
			return 0;
		}
		slot->ctx = &gm_CannonTowerSlotStates[i];
		slot->fn = (void*) gm_NotifyDomizilCallback;
	}
	return 1;
}
