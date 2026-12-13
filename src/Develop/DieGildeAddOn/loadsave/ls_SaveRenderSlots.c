#include "Develop/DieGildeAddOn/game/game_data.h"
unsigned int vfs_fwrite(void* outBuffer, int elementSize, int elementCount, char* streamCtx);

extern int d2_ActiveCannonUiState[8];
extern char gm_CannonTowers[];
#define ADDR_9A9200 ((int) &d2_ActiveCannonUiState[0])
#define ADDR_9A9204 ((int) &d2_ActiveCannonUiState[1])
#define ADDR_9A9208 ((int) &d2_ActiveCannonUiState[2])
#define ADDR_9A9214 ((int) &d2_ActiveCannonUiState[5])
#define ADDR_9A9218 ((int) &d2_ActiveCannonUiState[6])
#define ADDR_9A921C ((int) &d2_ActiveCannonUiState[7])
#define ADDR_7731F0 ((int) (gm_CannonTowers + 0x38))
#define ADDR_773D70 ((int) &g_citizen_count)
/* ADDRESS: GOLD 0x004ed480 */
/* ADDRESS: GOLDTL 0x004ef2e0 */
/* ADDRESS: GOLDDE 0x004db650 */
int ls_SaveRenderSlots(int f)
{
	char* stream;
	int p;

	stream = (char*) f;
	if (vfs_fwrite(gm_CannonLastUpdateTime, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((gm_CannonLastUpdateTime + 0x4), 2, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((gm_CannonLastUpdateTime + 0x6), 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((gm_CannonLastUpdateTime + 0xa), 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ADDR_9A9200, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ADDR_9A9204, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ADDR_9A9208, 0xc, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ADDR_9A9214, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ADDR_9A9218, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ADDR_9A921C, 4, 1, stream) <= 0) {
		return 0;
	}
	p = (int) &g_citizen_count - 0xb80;
	do {
		if (vfs_fwrite((void*) (p - 0x38), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p - 0x30), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p - 0x2c), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p - 0x28), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p - 0x24), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p - 0x20), 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p - 0x10), 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) p, 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x20), 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x30), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x34), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x38), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x3c), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x44), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x48), 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x58), 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x68), 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x88), 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x98), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x9c), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0xa0), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0xa4), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0xac), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0xb0), 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0xc0), 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0xd0), 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0xf0), 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x100), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x104), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x108), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x10c), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x114), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) (p + 0x118), 0xc, 1, stream) <= 0) {
			return 0;
		}
		p += 0x170;
	} while (p < (int) &g_citizen_count);
	return 1;
}
