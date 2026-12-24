/* Callee in command.c takes uchar*; char* matches this TU call site. */
int cm_GetBuildingStatCount(char*);

/* ADDRESS: GOLD 0x004ef440 */
/* ADDRESS: GOLDTL 0x004f13a0 */
/* ADDRESS: GOLDDETL 0x004dd610 */
/* ADDRESS: GOLDDE 0x004ef440 */
int cm_CountOccupiedBuildingStats(char* building)
{
	int stat_count;
	int occupied_count;
	char* stat_entry;

	stat_count = cm_GetBuildingStatCount(building);
	occupied_count = 0;
	if (stat_count == 0) {
		return 0;
	}
	if (stat_count > 0) {
		stat_entry = *(char**) (*(char**) (building + 0x65) + 0x20);
		do {
			if (*(int*) stat_entry != -1) {
				occupied_count++;
			}
			stat_entry += 0x44;
		} while (--stat_count != 0);
	}
	return occupied_count;
}
