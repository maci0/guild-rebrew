#include <stdio.h>
extern char str_rb[3];

/* ADDRESS: GOLDTL 0x00423920 */
long sbs_GetFileSize(char* path)
{
	FILE* sample_file;
	long file_size;

	file_size = 0;
	sample_file = fopen(path, str_rb);
	if (sample_file != 0) {
		fseek(sample_file, 0, 2);
		file_size = ftell(sample_file);
		fclose(sample_file);
	}
	return file_size;
}
