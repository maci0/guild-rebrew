

int gm_FindMatchingLawEntry(int);

int gm_HasMatchingLawEntry(int a)
{
	return gm_FindMatchingLawEntry(a) >= 0;
}
