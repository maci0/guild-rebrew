char* d3sm_GetObjectSuperMap(char*);

/* ADDRESS: GOLDTL 0x00409020 */

int ch_IsNextPathSegmentClear(char* walk_object)
{
	char* walk_action;
	char* supermap;
	unsigned char* waypoint;
	int waypoint_count;
	int first;
	int segment;
	int last;
	int cell_type;
	int is_clear;

	walk_action = *(char**) (walk_object + 0x128);
	supermap = d3sm_GetObjectSuperMap(walk_object);
	waypoint_count = *(int*) (walk_action + 0xf0);
	is_clear = 1;
	if (waypoint_count < 2) {
		return is_clear;
	}
	first = *(int*) (walk_action + 0xf8);
	last = first + 2 < waypoint_count - 2 ? first + 2 : waypoint_count - 2;
	for (segment = first < 1 ? 1 : first; segment < last; segment++) {
		waypoint = *(unsigned char**) (walk_action + 0xf4) + segment * 2;
		cell_type =
			*(int*) (*(char**) (supermap + 0x24) + (waypoint[1] * *(int*) (supermap + 0x20) + waypoint[0]) * 0x1c);
		if (cell_type == 0 || cell_type == 0xd) {
			is_clear = 0;
			break;
		}
	}
	return is_clear;
}
