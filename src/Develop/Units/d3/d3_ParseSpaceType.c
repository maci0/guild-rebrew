/* clang-format off */
#include <string.h>
/* clang-format on */

extern const char str_space[];

/* ADDRESS: GOLD 0x0044ee20 */
/* ADDRESS: GOLDTL 0x0044d700 */
/* ADDRESS: GOLDDETL 0x00443470 */
/* ADDRESS: GOLDDE 0x0044ee50 */
void d3_ParseSpaceType(int unused, char* out)
{
	char* t;

	t = strtok(0, str_space);
	*out = 0;
	if (strcmp(t, "LOCAL") == 0) {
		*out = 1;
		return;
	}
	if (strcmp(t, "ANIM") == 0) {
		*out = 2;
	}
}
