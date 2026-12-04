

int strncpy(int, int, int);

int sbs_GetRootSetName(int nameBuf, int bufSize)
{
	int r = 0;

	if (*(int*) 0x6b7d68 != 0) {
		strncpy(nameBuf, *(int*) 0x6b7d68, bufSize);
	} else {
		r = -1;
	}
	return r;
}
