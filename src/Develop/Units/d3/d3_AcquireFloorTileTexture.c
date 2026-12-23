typedef struct ColorKey {
	unsigned char c[4];
} ColorKey;

char* d3_FindFloorTileCacheEntry(
	unsigned char* grid,
	unsigned int dimension,
	unsigned int x,
	unsigned int y,
	unsigned int extent,
	unsigned int* checksum
);
void* d3_AcquireFloorTextureCacheSlot(void);
int* d3_CreateHardwareTexture(
	char* name,
	int texSize,
	ColorKey colorKey,
	unsigned char flagBit0,
	unsigned char frameDelay,
	char noMipmaps
);

extern unsigned int d3_FloorTileTexResolution;
extern unsigned char g_633750;
extern unsigned char g_633751;
extern char g_63373c;

/* ADDRESS: GOLD 0x0043fc10 */
/* ADDRESS: GOLDDE 0x0043fc10 */
int d3_AcquireFloorTileTexture(
	unsigned char* grid,
	unsigned int dim,
	unsigned int x,
	unsigned int y,
	unsigned int extent,
	int arg6
)
{
	unsigned int checksum;
	char* p;
	int* slot;

	p = d3_FindFloorTileCacheEntry(grid, dim, x, y, extent, &checksum);
	if (p != 0) {
		return *(int*) p;
	}
	slot = (int*) d3_AcquireFloorTextureCacheSlot();
	if (slot != 0) {
		char names[5][7] = {"*", "*fltx1", "*fltx2", "*", "*fltx4"};
		unsigned int j;
		unsigned int i;
		unsigned int mask;
		unsigned int size;
		unsigned int lim;
		char* s;
		char* d;
		char c;
		ColorKey key;

		slot[2] = extent;
		mask = dim - 1;
		for (j = 0; j <= extent; j++) {
			for (i = 0; i <= extent; i++) {
				((unsigned char (*)[5])(slot + 9))[j][i] = grid[((x + i) & mask) + ((j + y) & mask) * dim];
			}
		}
		slot[3] = checksum;
		slot[8] = extent;
		slot[5] = x;
		slot[6] = y;
		slot[4] = arg6;
		if (slot[0] == 0) {
			size = (0x40 >> g_633750) * extent;
			lim = d3_FloorTileTexResolution << g_633751;
			if (size >= lim) {
				size = lim;
			}
			slot[7] = size;
			*(int*) &key = 0;
			key.c[0] = 0xff;
			slot[0] = (int) d3_CreateHardwareTexture(names[extent], size, key, 0, 0, g_63373c);
			((int*) slot[0])[0x16] = 0;
		}
		else {
			s = names[extent];
			d = (char*) slot[0];
			do {
				c = *s++;
				*d++ = c;
			} while (c != 0);
		}
		((int**) slot[0])[0x13] = slot;
		*(char*) (slot + 0x10) = 0;
		return slot[0];
	}
	return 0;
}
