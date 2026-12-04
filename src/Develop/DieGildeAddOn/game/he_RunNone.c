#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_he_RunNone_invalid[];


void __cdecl sprintf(void*, void*, int, void*);

/* ADDRESS: GOLDDE 0x0052baa0 */
void __cdecl he_RunNone(void* event)
{
	char buf[0x100];
	unsigned int idx;

	idx = *(unsigned short*) ((char*) event + 8);
	sprintf(buf, str_he_RunNone_invalid, *(unsigned char*) event, gm_EntityNameField + idx * 0x21c);
}
