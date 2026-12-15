#include <stdio.h>
extern char str_rb[3];

/* ADDRESS: GOLDTL 0x00423920 */
long sbs_GetFileSize(char* path)
{
	FILE* f;
	long r;

	r = 0;
	f = fopen(path, str_rb);
	if (f != 0) {
		fseek(f, 0, 2);
		r = ftell(f);
		fclose(f);
	}
	return r;
}
