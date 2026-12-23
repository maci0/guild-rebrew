
int sscanf(char*, char*, ...);

/* ADDRESS: GOLDDETL 0x004191b0 */
char d3_ParseDisplayMode(char* str, int* mode)
{
	char ok;

	ok = 0;
	if (str != 0 && *str != 0 && mode != 0) {
		mode[2] = 0;
		ok = sscanf(str, "%ux%ux%ux%u", mode, mode + 1, mode + 3, mode + 2) == 4;
	}
	return ok;
}
