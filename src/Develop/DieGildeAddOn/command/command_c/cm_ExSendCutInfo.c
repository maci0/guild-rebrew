#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
struct cut_4c9d10 {
	int f0;
	int time;
	int ready;
	int fc;
	int id;
	int rest[210];
};
/* SIZE 0x35c */

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
/* game_data.h declares this for the other clients only. */
#if defined(REBREW_GOLD)
extern volatile int gm_GameTicks;
#endif

int sprintf(char*, char*, ...);


/* ADDRESS: GOLD 0x004c9170 */
/* ADDRESS: GOLDTL 0x004c9d10 */
/* ADDRESS: GOLDDE 0x004b74f0 */
int cm_ExSendCutInfo(char* cmd, char* out)
{
	char buf[0x100];
	int i;

	for (i = 0; i < 16; i++) {
		if (((struct cut_4c9d10*)cut_ParticipantSlots)[i].id == *(int*) (cmd + 0x10)) {
			if (cut_ActiveCutscene != 0 && *cut_ActiveCutscene == *(int*) (cmd + 0x14)) {
				((struct cut_4c9d10*)cut_ParticipantSlots)[i] = (*(struct cut_4c9d10*) cm_IncomingPacketData);
				((struct cut_4c9d10*)cut_ParticipantSlots)[i].fc = 0;
				sprintf(buf, "cm_ExSendCutInfo: PlayerId:%i Valid:%i  Ready:%i  Time:%i",
				    ((struct cut_4c9d10*)cut_ParticipantSlots)[i].id, ((struct cut_4c9d10*)cut_ParticipantSlots)[i].ready, ((struct cut_4c9d10*)cut_ParticipantSlots)[i].time, gm_GameTicks);
			}
			break;
		}
	}
	if (i >= 16) {
		if (cut_ActiveCutscene != 0 && *cut_ActiveCutscene == *(int*) (cmd + 0x14))
			sprintf(buf, "cm_ExSendCutInfo(): io-buffer has not been written, because player not found (player id %i)",
			    *(int*) (cmd + 0x10));
		return 1;
	}
	if (out != 0) {
		out[0] = 1;
		out[1] = 8;
		*(struct cut_4c9d10**) (out + 6) = &((struct cut_4c9d10*)cut_ParticipantSlots)[i];
	}
	return 0;
}
unsigned char _dpad_9b0820[1536];
