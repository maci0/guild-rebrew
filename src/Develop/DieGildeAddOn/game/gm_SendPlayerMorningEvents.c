/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include <string.h>

#include "Develop/client_types.h"
/* clang-format on */

#pragma pack(2)

#pragma pack()
/* SIZE 0xe */

void cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDTL 0x004b1a90 */
/* ADDRESS: GOLDDETL 0x0049fdb0 */
/* ADDRESS: GOLDDE 0x004b1950 */
/* ADDRESS: GOLD 0x004b1950 */
int gm_SendPlayerMorningEvents(void)
{
	char msg[0xf8];
	GAME_TIMESTAMP stamp;
	char* rec;
	int n;
	int sent;
	int id;

	stamp = *(GAME_TIMESTAMP*) &gm_GameTime;
	stamp.hour = 0xa;
	stamp.minute = 0;
	sent = 0;
	n = 0;
	rec = (char*) &gm_EntityIdField;
	do {
		if (sent >= 8) {
			break;
		}
		if (gm_IsSlotPlayerPerson(n) != 0) {
			memset(msg, 0, sizeof(msg));
			id = *(int*) rec;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = id;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = id;
			msg[4] = 0x55;
			msg[0x36] = 9;
			*(GAME_TIMESTAMP*) (msg + 0x28) = stamp;
			cm_SendCopyEntityData(msg);
			sent++;
		}
		n++;
		rec += 0x21c;
	} while ((int) rec < (int) &gm_EntitySlotTableEnd);
	return 1;
}
