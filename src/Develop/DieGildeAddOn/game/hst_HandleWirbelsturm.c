


#include <string.h>




// SIZE 0xe

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;
extern char* gm_CityEntity;

void __cdecl cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDDE 0x0049e4b0 */
int __cdecl hst_HandleWirbelsturm(void)
{
	char m[0xf8];

	memset(m, 0, sizeof(m));
	m[4] = 0x50;
	((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
	*(int*) (m + 0x58) = -1;
	m[0x36] = 2;
	*(int*) (m + 0x9c) = 1000;
	*(pos14_7f4c00*) (m + 0x28) = (*&gm_GameTime);
	((HE_MESSAGE_HEADER*) m)->f_2c.s16 = 0x10;
	cm_SendCopyEntityData(m);
	return 1;
}
