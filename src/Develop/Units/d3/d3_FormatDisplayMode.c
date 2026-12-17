extern char str_uxuxuxu[];

int sprintf(char*, const char*, ...);

/* ADDRESS: GOLDDETL 0x00418f90 */
char* d3_FormatDisplayMode(int* mode, char* buf)
{
	char* result;

	result = 0;
	if (mode != 0 && buf != 0) {
		sprintf(buf, (char*) &str_uxuxuxu, mode[0], mode[1], mode[3], mode[2]);
		result = buf;
	}
	return result;
}
