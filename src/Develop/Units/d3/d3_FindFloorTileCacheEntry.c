#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"
#include <string.h>

/* Inferred from wrapped patch hashing and the 68-byte cache-entry scan. */
/* ADDRESS: GOLD 0x0043fb00 */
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
	unsigned int row;
	unsigned char* p;
	unsigned int column, mask, side, key, count, i;
	char* entries;
	char* entry;
	mask = dimension - 1;
	side = extent + 1;
	p = patch;
	memset(p, 0, 25);
	for (row = 0; row < side; ++row) {
		for (column = 0; column < side; ++column, ++p) {
			*p = grid[((y + row) & mask) * dimension + ((x + column) & mask)];
		}
	}
	key = vfs_CalcCrc32(patch, 25) + *(unsigned int*) &d3_CurrentContextIndex;
	if (checksum) {
		*checksum = key;
	}
	count = *(unsigned int*) 0x633744;
	entries = *(char**) 0x63374c;
	entry = entries;
	for (i = 0; i < count; ++i, entry += 68) {
		if (*(void**) entry != 0 && *(unsigned int*) (entry + 8) == extent && *(unsigned int*) (entry + 12) == key) {
			*(int*) (entries + i * 68 + 4) = *(int*) 0x63343c;
			return entry;
		}
	}
	return 0;
}
