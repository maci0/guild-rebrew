#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#pragma pack(push, 1)
typedef struct {
	int f00;
	int f04;
	int f08;
	short f0c;
} FEST_CLOCK;
#pragma pack(pop)

extern FEST_CLOCK gm_GameTime;

void gm_AddTime(FEST_CLOCK* clock, int days, int hours, int mins);
void cm_SendCopyEntityData(int packet);
void cm_SendSetHE(int mode, char* e);
ENTITY_SLOT* gm_LookupEntityRecordById(int entityId);

/* ADDRESS: GOLD 0x005438f0 */
/* ADDRESS: GOLDTL 0x0054b820 */
/* ADDRESS: GOLDDETL 0x00531cc0 */
/* ADDRESS: GOLDDE 0x005436a0 */
void he_StartFest(char* e)
{
	char buf[0xf8];
	ENTITY_SLOT* found;
	int i;

	((HE_ACTION_RECORD*) e)->action_state = 0;
	if ((e[0x78] & 4) != 0) {
		return;
	}
	*(FEST_CLOCK*) (e + 0x52) = gm_GameTime;
	gm_AddTime((FEST_CLOCK*) (e + 0x52), 0x18, 0, 0);
	((HE_ACTION_RECORD*) e)->f_56.s16 = 0x14;
	((HE_ACTION_RECORD*) e)->f_58 = 0;
	if (((HE_ACTION_RECORD*) e)->f_c0 == 1) {
		for (i = 0; i < 4; i++) {
			found = gm_LookupEntityRecordById(*(int*) (e + 0xac + i * 4));
			if (found != 0) {
				buf[4] = 0x36;
				((HE_MESSAGE_HEADER*) buf)->f_8.s32 = found->entity_id.s32;
				((HE_MESSAGE_HEADER*) buf)->f_c.s32 = -1;
				*(int*) (buf + 0x68) = 1;
				*(FEST_CLOCK*) (buf + 0x58) = *(FEST_CLOCK*) (e + 0x52);
				*(int*) (buf + 0x6c) = ((HE_ACTION_RECORD*) e)->serial;
				if (found->entity_state.c == 6 || found->entity_state.c == 7) {
					buf[0x36] = 9;
				}
				else {
					buf[0x36] = 1;
				}
				cm_SendCopyEntityData((int) buf);
			}
		}
	}
	cm_SendSetHE(0, e);
}
