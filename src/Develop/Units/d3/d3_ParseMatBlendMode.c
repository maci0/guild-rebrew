#include <string.h>

extern char str_dquote[];


/* ADDRESS: GOLDTL 0x0044d080 */
/* ADDRESS: GOLDDE 0x00442e70 */
void __cdecl d3_ParseMatBlendMode(int a1, int* o)
{
	char* s;

	s = strtok(0, str_dquote);
	*((char*) o[4] + o[2] * 0xe0 + 0xc0) = 0;
	if (strcmp(s, "MIX") == 0) {
		*((char*) o[4] + o[2] * 0xe0 + 0xc0) = 1;
		return;
	}
	if (strcmp(s, "ADD") == 0) {
		*((char*) o[4] + o[2] * 0xe0 + 0xc0) = 2;
	}
}
