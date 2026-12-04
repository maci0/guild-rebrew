

extern int gm_PowerOfTwoMasks[];

/* ADDRESS: GOLDDE 0x004dd950 */
int __cdecl gm_MatchSlotEntryId(int* needle, int* list)
{
	int n;
	int i;

	i = 0;
	n = gm_PowerOfTwoMasks[*list];
	for (; i < n; i++) {
		if (*(int*) (*(char**) (list + 4) + i * 0x44) == *needle) {
			return 1;
		}
	}
	return 0;
}
