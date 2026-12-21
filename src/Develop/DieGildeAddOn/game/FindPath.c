extern int ch_PathUseForwardSearch;
extern int ch_PathGridMask;
extern int ch_PathGridShift;

/* SIZE 0xc */
struct path_421350 {
	int n;
	int max;
	unsigned char* cells;
};

/* SIZE 0x1c */
struct PATH_CELL_REF {
	char pad0[0x1a];
	unsigned short prev;
};

unsigned short RunForwardPathSearch(char*, int, int, int, int, int);
unsigned short RunBidirectionalPathSearch(char*, int, int, int, int, int);

/* Finds a path on a map and unrolls it into the caller's cell list. */
/* ADDRESS: GOLDTL 0x00421350 */
/* ADDRESS: GOLDDETL 0x0041e220 */
/* ADDRESS: GOLDDE 0x00424f30 */
unsigned short FindPath(struct path_421350* path, char* map, int x0, int y0, int x1, int y1, int flags)
{
	unsigned short r;
	unsigned short c;

	if (map == 0 || x1 > *(int*) (map + 0x20) || y1 > *(int*) (map + 0x20) || x1 < 0 || y1 < 0) {
		return 0xffff;
	}
	path->n = 0;
	if (ch_PathUseForwardSearch != 0) {
		r = RunForwardPathSearch(map, x0, y0, x1, y1, flags);
		if (r != 0xffff) {
			for (c = r; path->n < path->max && c != 0xffff; c = (*(struct PATH_CELL_REF**) (map + 0x24))[c].prev) {
				path->cells[path->n * 2] = *(unsigned char*) &ch_PathGridMask & (unsigned char) c;
				path->cells[path->n * 2 + 1] = (c >> *(unsigned short*) &ch_PathGridShift);
				path->n++;
			}
		}
	}
	else {
		r = RunBidirectionalPathSearch(map, x0, y0, x1, y1, flags);
		if (r != 0xffff) {
			for (c = r; path->n < path->max && c != 0xffff; c = (*(struct PATH_CELL_REF**) (map + 0x24))[c].prev) {
				path->cells[path->n * 2] = *(unsigned char*) &ch_PathGridMask & (unsigned char) c;
				path->cells[path->n * 2 + 1] = (c >> *(unsigned short*) &ch_PathGridShift);
				path->n++;
			}
		}
	}
	return r;
}
