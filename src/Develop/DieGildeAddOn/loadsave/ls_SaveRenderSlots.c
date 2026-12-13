#include "Develop/DieGildeAddOn/game/game_data.h"
unsigned int vfs_fwrite(void* outBuffer, int elementSize, int elementCount, char* streamCtx);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4db650: addresses read from its body (D18) */
#define ADDR_9A9200 0x9512c0
#define ADDR_9A9204 0x9512c4
#define ADDR_9A9208 0x9512c8
#define ADDR_9A9214 0x9512d4
#define ADDR_9A9218 0x9512d8
#define ADDR_9A921C 0x9512dc
#define ADDR_7731F0 0x71c510 /* gm_CannonTowers 0x71c4d8 + 0x38 */
#define ADDR_773D70 0x71d090 /* gm_CannonTowers + 0xbb8 */
#elif defined(REBREW_GOLD)
#define ADDR_9A9200 0x925100
#define ADDR_9A9204 0x925104
#define ADDR_9A9208 0x925108
#define ADDR_9A9214 0x925114
#define ADDR_9A9218 0x925118
#define ADDR_9A921C 0x92511c
#define ADDR_7731F0 0x6f1040
#define ADDR_773D70 0x6f1bc0
#else
#define ADDR_9A9200 0x9a9200
#define ADDR_9A9204 0x9a9204
#define ADDR_9A9208 0x9a9208
#define ADDR_9A9214 0x9a9214
#define ADDR_9A9218 0x9a9218
#define ADDR_9A921C 0x9a921c
#define ADDR_7731F0 0x7731f0
#define ADDR_773D70 0x773d70
#endif
/* ADDRESS: GOLD 0x004ed480 */
/* ADDRESS: GOLDTL 0x004ef2e0 */
/* ADDRESS: GOLDDE 0x004db650 */
int ls_SaveRenderSlots(int f)
{
	char* stream;
	char* p;

	stream = (char*) f;
	if (vfs_fwrite(gm_CannonLastUpdateTime, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((char*) gm_CannonLastUpdateTime + 0x4, 2, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((char*) gm_CannonLastUpdateTime + 0x6, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((char*) gm_CannonLastUpdateTime + 0xa, 4, 1, stream) <= 0) {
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
	p = (char*) &g_citizen_count - 0xb80;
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
	} while (p < (char*) &g_citizen_count);
	return 1;
}
