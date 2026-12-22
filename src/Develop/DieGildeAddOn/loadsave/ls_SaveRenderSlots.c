#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
unsigned int vfs_fwrite(void* outBuffer, int elementSize, int elementCount, char* streamCtx);

extern int d2_ActiveCannonUiState[8];
extern Slot170_7731b8 gm_CannonTowers[8];
/* ADDRESS: GOLD 0x004ed480 */
/* ADDRESS: GOLDTL 0x004ef2e0 */
/* ADDRESS: GOLDDETL 0x004db650 */
/* ADDRESS: GOLDDE 0x004ed480 */
int ls_SaveRenderSlots(int stream_handle)
{
	char* stream;
	int cannon_record_cursor;
	int next_record_cursor;

	stream = (char*) stream_handle;
	if (vfs_fwrite(gm_CannonLastUpdateTime, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((gm_CannonLastUpdateTime + 0x4), 2, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((gm_CannonLastUpdateTime + 0x6), 4, 1, stream) <= 0) {
		return 0;
	}
	{
		if (vfs_fwrite((gm_CannonLastUpdateTime + 0xa), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((int) &d2_ActiveCannonUiState[0]), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((int) &d2_ActiveCannonUiState[1]), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((int) &d2_ActiveCannonUiState[2]), 0xc, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((int) &d2_ActiveCannonUiState[5]), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((int) &d2_ActiveCannonUiState[6]), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((int) &d2_ActiveCannonUiState[7]), 4, 1, stream) <= 0) {
			return 0;
		}
		cannon_record_cursor = (int) gm_CannonTowers + 0x38;
		do {
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x38), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x30), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x2c), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x28), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x24), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x20), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x10), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) cannon_record_cursor, 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x20), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x30), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x34), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x38), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x3c), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x44), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x48), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x58), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x68), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x88), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x98), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x9c), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xa0), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xa4), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xac), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xb0), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xc0), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xd0), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xf0), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x100), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x104), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x108), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x10c), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x114), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x118), 0xc, 1, stream) <= 0) {
				return 0;
			}
			next_record_cursor = cannon_record_cursor + 0x170;
			cannon_record_cursor = next_record_cursor;
		} while (next_record_cursor < (int) gm_CannonTowers + 0xbb8);
		return 1;
	}
}
