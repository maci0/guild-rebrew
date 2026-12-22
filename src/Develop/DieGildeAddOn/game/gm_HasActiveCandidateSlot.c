/* Walks the stride-0x44 record array candidate_query[4] while the candidate_count the g_6652f8
 * table holds for *candidate_query has entries left, and reports whether a live (non -1)
 * slot was reached. */
extern int gm_PowerOfTwoMasks[];
/* ADDRESS: GOLDTL 0x004f1860 */
int gm_HasActiveCandidateSlot(int* a1, int* candidate_query)
{
	int candidate_count;
	int candidate_index;
	int* candidate_record;

	candidate_index = 0;
	candidate_count = *(int*) (((int) gm_PowerOfTwoMasks) + *candidate_query * 4);
	if (candidate_count <= 0) {
		return 0;
	}
	candidate_record = (int*) candidate_query[4];
	do {
		if (*candidate_record != -1) {
			return 1;
		}
		candidate_index++;
		candidate_record = (int*) ((char*) candidate_record + 0x44);
	} while (candidate_index < candidate_count);
	return 0;
}
