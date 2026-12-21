/* clang-format off */
#include "Develop/DieGildeAddOn/auxillary/bk_box.h"
/* clang-format on */

extern char str_rd_GetBKSize_Unbekannter_Bauplatz_s[];

int strcmpi(char*, char*);
int sprintf(char*, char*, ...);

/* ADDRESS: GOLDDETL 0x004abac0 */
/* ADDRESS: GOLDDE 0x004bd6a0 */
char* rd_GetBKSize(char* name)
{
	char buf[0x40];
	int i;

	for (i = 0; i < g_aux_entity_count; i++) {
		if (strcmpi(name, (char*) g_aux_entity_buffer + i * 0x60) == 0) {
			return (char*) g_aux_entity_buffer + i * 0x60;
		}
	}
	sprintf(buf, str_rd_GetBKSize_Unbekannter_Bauplatz_s, name);
	return 0;
}
