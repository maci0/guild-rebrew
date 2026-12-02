#include <string.h>


/* ADDRESS: GOLD 0x0044ee20 */
/* ADDRESS: GOLDTL 0x0044d700 */
/* ADDRESS: GOLDDE 0x00443470 */
void __cdecl d3_ParseSpaceType(int unused, char* out)
{
	char* t;

	t = strtok(0, " ");
	*out = 0;
	if (strcmp(t, "LOCAL") == 0) {
		*out = 1;
		return;
	}
	if (strcmp(t, "ANIM") == 0) {
		*out = 2;
	}
}
