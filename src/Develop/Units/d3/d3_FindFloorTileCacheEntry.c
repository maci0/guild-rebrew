#include <string.h>
extern int d3_CurrentContextIndex;
unsigned int __cdecl vfs_CalcCrc32(unsigned char*, unsigned int);

/* Inferred from wrapped patch hashing and the 68-byte cache-entry scan. */
/* ADDRESS: GOLD 0x0043fb00 */
char* __cdecl d3_FindFloorTileCacheEntry(unsigned char* grid, unsigned int dimension,
    unsigned int x, unsigned int y, unsigned int extent, unsigned int* checksum)
{
    unsigned char patch[25];
    unsigned int row, column, mask, side, key, count, i;
    char* entries;
    char* entry;
    mask = dimension - 1;
    side = extent + 1;
    memset(patch, 0, 25);
    for (row = 0; row < side; ++row) {
        for (column = 0; column < side; ++column)
            patch[row * 5 + column] = grid[((y + row) & mask) * dimension + ((x + column) & mask)];
    }
    key = vfs_CalcCrc32(patch, 25) + *(unsigned int*) &d3_CurrentContextIndex;
    if (checksum) *checksum = key;
    count = *(unsigned int*)0x633744;
    entries = *(char**)0x63374c;
    entry = entries;
    for (i = 0; i < count; ++i, entry += 68) {
        if (*(void**)entry != 0 && *(unsigned int*)(entry + 8) == extent &&
            *(unsigned int*)(entry + 12) == key) {
            *(int*)(entries + i * 68 + 4) = *(int*)0x63343c;
            return *(char**)0x63374c + i * 68;
        }
    }
    return 0;
}
