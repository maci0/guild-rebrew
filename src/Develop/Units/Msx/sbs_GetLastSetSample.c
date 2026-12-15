char* sbs_FindSet(int);

/* ADDRESS: GOLDTL 0x00423a10 */
char* sbs_GetLastSetSample(int setNameAddress)
{
	char* setRecord;
	char* sampleEntry;

	sampleEntry = 0;
	setRecord = sbs_FindSet(setNameAddress);
	if (setRecord != 0) {
		sampleEntry = *(char**) (setRecord + 0x38);
		if (sampleEntry != 0) {
			while (*(char**) (sampleEntry + 0x104) != 0) {
				sampleEntry = *(char**) (sampleEntry + 0x104);
			}
		}
	}
	return sampleEntry;
}
