unsigned short FindPath(void* path, char* map, int x0, int y0, int x1, int y1, int flags);

/* Picks the nearest walkable cell to (x, y) when no grid index was supplied. */
/* ADDRESS: GOLDTL 0x004bdbe0 */
/* ADDRESS: GOLDDETL 0x004ab760 */
/* ADDRESS: GOLDDE 0x004bd340 */
int ai_FindPathFromNearestWalkable(int obj, int x, int y, int i, int j)
{
	char* map;
	int* cell;
	int n;
	int row;
	int offset;
	int col;
	int dx;
	int dy;
	int d;
	float best;

	if (j < 0 || i < 0) {
		map = *(char**) (obj + 4);
		n = *(int*) (map + 0x20);
		best = (n * n * 2);
		i = -1;
		j = -1;
		if (n < 1) {
			return 0;
		}
		dy = -y;
		for (row = 0, offset = 0; row < n; row++, offset += n * 0x1c) {
			col = 0;
			dx = -x;
			cell = (int*) (*(char**) (map + 0x24) + offset);
			do {
				if (*cell == 6 || *cell == 0xb) {
					d = dy * dy + dx * dx;
					if ((float) d < best) {
						best = d;
						i = col;
						j = row;
					}
				}
				cell += 7;
				col++;
				dx++;
			} while (col < n);
			dy++;
		}
	}
	if ((j >= 0) && (i >= 0)) {
		*(int*) (obj + 0x1014) = 0;
		*(int*) (obj + 0x1018) = 0x400;
		*(int*) (obj + 0x101c) = obj + 0x10;
		return FindPath((void*) (obj + 0x1014), *(char**) (obj + 4), x, y, i, j, 3) != 0xffff;
	}
	return 0;
}
