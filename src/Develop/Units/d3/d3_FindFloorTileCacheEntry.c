#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_gold_cache_views.h"
#include "Develop/Units/vfs/vfs.h"

#include <string.h>

/* Inferred from wrapped patch hashing and the 68-byte cache-entry scan. */
/* ADDRESS: GOLD 0x0043fb00 */
/* ADDRESS: GOLDDE 0x0043fb00 */
char* d3_FindFloorTileCacheEntry(
	unsigned char* grid,
	unsigned int dimension,
	unsigned int x,
	unsigned int y,
	unsigned int extent,
	unsigned int* checksum
)
{
	unsigned char patch[25];
	volatile unsigned int patchSize;
	volatile unsigned char* patchPtr;
	unsigned int row, column, mask, side, key, count, slot_index;
	char* entries;
	char* entry;
	mask = dimension - 1;
	side = extent + 1;
	patchSize = 25;
	patchPtr = patch;
	memset((void*) patchPtr, 0, patchSize);
	for (row = 0; row < side; ++row) {
		for (column = 0; column < side; ++column) {
			patch[row * 5 + column] = grid[((y + row) & mask) * dimension + ((x + column) & mask)];
		}
	}
	key = vfs_CalcCrc32(patch, 25) + *(unsigned int*) &d3_CurrentContextIndex;
	if (checksum) {
		*checksum = key;
	}
	count = GOLD_FLOOR_CACHE_CAPACITY;
	entries = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
	for (slot_index = 0; slot_index < count; ++slot_index) {
		entry = entries + slot_index * 68;
		if (*(void**) entry != 0 && *(unsigned int*) (entry + 8) == extent && *(unsigned int*) (entry + 12) == key) {
			*(int*) (entry + 4) = *(int*) GOLD_D3_TICK_ADDRESS;
			return entry;
		}
	}
	return 0;
}
