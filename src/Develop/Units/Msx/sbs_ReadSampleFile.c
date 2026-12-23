#include <stdio.h>

/* ADDRESS: GOLDTL 0x00423bf0 */
int sbs_ReadSampleFile(char* path, int* d)
{
	int r;
	FILE* f;

	r = 0;
	f = fopen(path, "rb");
	if (d[1] != 0 && f != 0) {
		if (fread((void*) d[2], d[1], 1, f) != 1) {
			r = -1;
		}
		fclose(f);
		return r;
	}
	return -1;
}
