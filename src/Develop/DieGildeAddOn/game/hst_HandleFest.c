#include <string.h>

/* SIZE 0xe */

#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char* gm_CityEntity;

int atoi(char*);
void cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDDETL 0x0049e230 */
/* ADDRESS: GOLDDE 0x004afdd0 */
int hst_HandleFest(int sel, int id, char* arg)
{
	char m[0xf8];

	if (*arg != '-') {
		return 0;
	}
	if (atoi(arg + 1) > 0) {
		memset(m, 0, sizeof(m));
		m[4] = 0x53;
		((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_CityEntity + 4);
		((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
		m[0x36] = 1;
		m[0x58] = 0;
		*(pos14_7f4c00*) (m + 0x28) = (*&gm_GameTime);
		((HE_MESSAGE_HEADER*) m)->game_time_hour.s16 = 0xc;
		*(int*) (m + 0x2e) = 0;
		cm_SendCopyEntityData(m);
	}
	return 1;
}
