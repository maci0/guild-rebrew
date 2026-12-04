


#include <string.h>




// SIZE 0xe

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_message_7d.h"
extern pos14_7f4c00 gm_GameTime;
extern char* gm_CityEntity;

void __cdecl cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDDE 0x0049e390 */
int __cdecl hst_HandleAufstand(void)
{
	char msg[0xf8];

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x7d;
	((HE_MESSAGE_7D*) msg)->f_8 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_7D*) msg)->f_c = -1;
	msg[0x36] = 1;
	((HE_MESSAGE_7D*) msg)->f_58 = 1;
	*(pos14_7f4c00*) (msg + 0x28) = (*&gm_GameTime);
	((HE_MESSAGE_7D*) msg)->f_2c = 8;
	((HE_MESSAGE_7D*) msg)->f_2e = 0;
	cm_SendCopyEntityData(msg);
	return 1;
}
