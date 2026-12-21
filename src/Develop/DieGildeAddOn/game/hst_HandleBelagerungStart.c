#include <string.h>

/* SIZE 0xe */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDDETL 0x0049e2e0 */
/* ADDRESS: GOLDDE 0x004afe80 */
int hst_HandleBelagerungStart(void)
{
	char m[0xf8];
	char* p;

	memset(m, 0, sizeof(m));
	m[4] = 0x7f;
	*(pos14_7f4c00*) (m + 0x28) = (*&gm_GameTime);
	((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
	((HE_MESSAGE_HEADER*) m)->game_time_hour.s16 = 8;
	*(int*) (m + 0x2e) = 0;
	m[0x36] = 1;
	for (p = gm_EntityIdField; (int) p < (int) (gm_EntityIdField + 0x65400); p += 0x21c) {
		if (p[-2] == 6 || p[-2] == 7) {
			((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) p;
			*(int*) (m + 0x58) = *(int*) p;
			cm_SendCopyEntityData(m);
		}
	}
	return 1;
}
