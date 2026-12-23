char* d3sm_GetObjectSuperMap(char*);

/* ADDRESS: GOLDTL 0x00409020 */
int ch_IsNextPathSegmentClear(char* walk_object)
{
	char* walk_action;
	char* supermap;
	unsigned char* waypoint_pair;
	int waypoint_count;
	int segment_index;
	int segment_limit;
	int grid_width;
	int cell_type;
	int is_clear;

	walk_action = *(char**) (walk_object + 0x128);
	supermap = d3sm_GetObjectSuperMap(walk_object);
	waypoint_count = *(int*) (walk_action + 0xf0);
	is_clear = 1;
	if (waypoint_count < 2) {
		return is_clear;
	}
	segment_index = *(int*) (walk_action + 0xf8);
	segment_limit = segment_index + 2 < waypoint_count - 2 ? segment_index + 2 : waypoint_count - 2;
	if (segment_index <= 0) {
		segment_index = 1;
	}
	if (segment_index >= segment_limit) {
		goto done;
	}
	grid_width = *(int*) (supermap + 0x20);
	supermap = *(char**) (supermap + 0x24);
	waypoint_pair = *(unsigned char**) (walk_action + 0xf4) + segment_index * 2;
	while (1) {
		cell_type = *(int*) (supermap + ((waypoint_pair[1] * grid_width + waypoint_pair[0]) * 7) * 4);
		if (cell_type == 0 || cell_type == 0xd) {
			is_clear = 0;
			goto done;
		}
		segment_index = segment_index + 1;
		waypoint_pair = waypoint_pair + 2;
		if (segment_index >= segment_limit) {
			goto done;
		}
	}
done:
	return is_clear;
}
