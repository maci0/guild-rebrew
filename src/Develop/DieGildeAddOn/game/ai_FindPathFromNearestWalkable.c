/* The walkability map: size x size cells, row by row. */
typedef struct {
	int type;
	int rest[6];
} AI_WALK_CELL;

typedef struct {
	char pad00[0x20];
	int size;
	AI_WALK_CELL* cells;
} AI_WALK_MAP;

unsigned short FindPath(void* path, char* map, int x0, int y0, int x1, int y1, int flags);

/* Picks the nearest walkable cell to (x, y) when no grid index was supplied. */
/* ADDRESS: GOLDTL 0x004bdbe0 */
/* ADDRESS: GOLDDETL 0x004ab760 */
/* ADDRESS: GOLDDE 0x004bd340 */
int ai_FindPathFromNearestWalkable(int obj, int x, int y, int i, int j)
{
	AI_WALK_MAP* map;
	int row;
	int col;
	int dx;
	int dy;
	float d;
	float best;

	if (i < 0 || j < 0) {
		map = *(AI_WALK_MAP**) (obj + 4);
		best = map->size * map->size * 2;
		i = -1;
		j = -1;
		for (row = 0; row < map->size; row++) {
			for (col = 0; col < map->size; col++) {
				if (map->cells[row * map->size + col].type == 6 || map->cells[row * map->size + col].type == 0xb) {
					dx = col - x;
					dy = row - y;
					if ((d = dx * dx + dy * dy) < best) {
						best = d;
						i = col;
						j = row;
					}
				}
			}
		}
	}
	if (i >= 0 && j >= 0) {
		*(int*) (obj + 0x1014) = 0;
		*(int*) (obj + 0x1018) = 0x400;
		*(int*) (obj + 0x101c) = obj + 0x10;
		return FindPath((void*) (obj + 0x1014), *(char**) (obj + 4), x, y, i, j, 3) != 0xffff;
	}
	return 0;
}
