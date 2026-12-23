/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int sprintf(char*, const char*, ...);

/* ADDRESS: GOLD 0x0053d6d0 */
/* ADDRESS: GOLDDETL 0x0052baa0 */
/* ADDRESS: GOLDDE 0x0053d470 */
void he_RunNone(void* event)
{
	char buf[0x100];
	unsigned int idx;

	idx = *(unsigned short*) ((char*) event + 8);
	sprintf(
		buf,
		"he_RunNone(): Invalid HE-Type : %i, von Spieler %s",
		*(unsigned char*) event,
		gm_EntityNameField + idx * 0x21c
	);
}
