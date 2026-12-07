char* sbs_FindRootSample(char* s);

/* ADDRESS: GOLDTL 0x00423cc0 */
int sbs_GetSetFileSize(char* s)
{
	int r = 0;
	char* p;

	p = sbs_FindRootSample(s);
	if (p != 0) {
		r = *(int*) (p + 0x100);
	}
	return r;
}
