#include <string.h>
extern const char str_dquote[];

/* ADDRESS: GOLDTL 0x0044d080 */
/* ADDRESS: GOLDDETL 0x00442e70 */
/* ADDRESS: GOLDDE 0x0044e840 */
/* ADDRESS: GOLD 0x0044e850 */
void d3_ParseMatBlendMode(int unused, int* material_context)
{
	char* blend_mode;

	blend_mode = strtok(0, str_dquote);
	*((char*) material_context[4] + material_context[2] * 0xe0 + 0xc0) = 0;
	if (strcmp(blend_mode, "MIX") == 0) {
		*((char*) material_context[4] + material_context[2] * 0xe0 + 0xc0) = 1;
		return;
	}
	if (strcmp(blend_mode, "ADD") == 0) {
		*((char*) material_context[4] + material_context[2] * 0xe0 + 0xc0) = 2;
	}
}
