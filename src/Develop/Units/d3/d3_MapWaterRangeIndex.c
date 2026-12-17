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
/* ADDRESS: GOLDDETL 0x00434d30 */
int d3_MapWaterRangeIndex(char* floor_cell, int x, int id, unsigned char tag)
{
	D3_WATER_RANGE_RECORD* range;
	int range_id;
	int mapped_vertex_index;

	mapped_vertex_index = -1;
	if (floor_cell != 0) {
		range = *(D3_WATER_RANGE_RECORD**) (floor_cell + 0x1b8);
		if (range != 0) {
			range_id = range->rangeId;
			while (range_id >= 0) {
				if (id == range_id && x >= range->rangeStart && x <= range->rangeEnd) {
					if (range->rangeTag == 0xff) {
						range->rangeTag = tag;
					}
					mapped_vertex_index = range->mappedRangeBase - range->rangeStart + x;
					break;
				}
				range_id = range[1].rangeId;
				range++;
			}
		}
	}
	return mapped_vertex_index;
}
