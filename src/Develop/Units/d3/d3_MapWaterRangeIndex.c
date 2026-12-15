typedef struct D3_WATER_RANGE_RECORD {
	int mappedRangeBase;
	int rangeId;
	int rangeStart;
	int rangeEnd;
	unsigned char rangeTag;
	char pad11[3];
} D3_WATER_RANGE_RECORD;
/* SIZE 0x14 */

/* ADDRESS: GOLDTL 0x0043c070 */
/* ADDRESS: GOLDDE 0x00434d30 */
int d3_MapWaterRangeIndex(char* a, int x, int id, unsigned char tag)
{
	D3_WATER_RANGE_RECORD* e;
	int k;
	int r;

	r = -1;
	if (a != 0) {
		e = *(D3_WATER_RANGE_RECORD**) (a + 0x1b8);
		if (e != 0) {
			k = e->rangeId;
			while (k >= 0) {
				if (id == k && x >= e->rangeStart && x <= e->rangeEnd) {
					if (e->rangeTag == 0xff) {
						e->rangeTag = tag;
					}
					r = e->mappedRangeBase - e->rangeStart + x;
					break;
				}
				k = e[1].rangeId;
				e++;
			}
		}
	}
	return r;
}
