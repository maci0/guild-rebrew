


#include <string.h>

#include "Develop/DieGildeAddOn/game/game_timestamp.h"


// SIZE 0xe

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;
extern char gm_EntityIdField[];

int __cdecl gm_IsSlotLivingPerson(int);
void __cdecl cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDDE 0x0049fb40 */
int __cdecl hst_CmdSoeldnerMarodieren(void)
{
	GAME_TIMESTAMP st;
	char m[0xf8];
	int i;

	st = (*(GAME_TIMESTAMP*)&gm_GameTime);
	memset(m, 0, sizeof(m));
	*(int*) ((char*) &st + 6) = 0;
	for (i = 0; i < 0x300; i++) {
		if (gm_IsSlotLivingPerson(i) != 0) {
			memset(m, 0, sizeof(m));
			st.hour = i % 4 + 0xd;
			m[4] = 0x58;
			((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_EntityIdField + i * 0x21c);
			((HE_MESSAGE_HEADER*) m)->f_c = *(int*) (gm_EntityIdField + i * 0x21c);
			m[0x36] = 1;
			*(GAME_TIMESTAMP*) (m + 0x28) = st;
			cm_SendCopyEntityData(m);
		}
	}
	return 1;
}
