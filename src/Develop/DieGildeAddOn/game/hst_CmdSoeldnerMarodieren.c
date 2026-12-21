/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/game_timestamp.h"
/* clang-format on */

/* SIZE 0xe */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
void cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDDETL 0x0049fb40 */
/* ADDRESS: GOLDDE 0x004b16e0 */
int hst_CmdSoeldnerMarodieren(void)
{
	GAME_TIMESTAMP st;
	char m[0xf8];
	int i;

	st = (*(GAME_TIMESTAMP*) &gm_GameTime);
	memset(m, 0, sizeof(m));
	*(int*) ((char*) &st + 6) = 0;
	for (i = 0; i < 0x300; i++) {
		if (gm_IsSlotLivingPerson(i) != 0) {
			memset(m, 0, sizeof(m));
			st.hour = i % 4 + 0xd;
			m[4] = 0x58;
			((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_EntityIdField + i * 0x21c);
			((HE_MESSAGE_HEADER*) m)->f_c.s32 = *(int*) (gm_EntityIdField + i * 0x21c);
			m[0x36] = 1;
			*(GAME_TIMESTAMP*) (m + 0x28) = st;
			cm_SendCopyEntityData(m);
		}
	}
	return 1;
}
