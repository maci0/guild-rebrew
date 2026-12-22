#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;
extern unsigned char g_slot_table[];

void he_FreeAction(char* e);
float gm_CalcActionCompletionTime(int idx, int* info);
void cm_SendCopyEntityData(char* msg);
void gm_AddTime(void*, int, int, int);

/* Drives the dozing state of one entity: a negative record flag resets the
 * timer, a sub-1.0 rest value keeps it idle for 0x14, otherwise a 0x25 packet
 * is queued and the record is marked busy. */
/* ADDRESS: GOLDTL 0x0056fcb0 */
/* ADDRESS: GOLDDETL 0x00555c70 */
/* ADDRESS: GOLDDE 0x00567660 */
/* ADDRESS: GOLD 0x00567900 */
void he_RunEntityFatigue(char* e)
{
	int info[4];
	char msg[0xf8];
	int state;

	state = ((HE_ACTION_RECORD*) e)->action_state;
	if (state < -2) {
		return;
	}
	if (state >= 0) {
		if (state != 0) {
			return;
		}
		if ((*(int*) (g_slot_table + (((HE_ACTION_RECORD*) e)->house) * 0x21c + 0x1c8) & 0x80000000) != 0) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime(e + 0x52, 4, 0, 0);
			return;
		}
		if (gm_CalcActionCompletionTime(((HE_ACTION_RECORD*) e)->house, info) >= 1.0) {
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x25;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
			msg[0x36] = 9;
			*(int*) (msg + 0x60) = 2;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (g_slot_table + (((HE_ACTION_RECORD*) e)->house) * 0x21c + 4);
			*(int*) (msg + 0x58) = *(int*) (g_slot_table + (((HE_ACTION_RECORD*) e)->house) * 0x21c + 4);
			cm_SendCopyEntityData(msg);
			*(int*) (g_slot_table + (((HE_ACTION_RECORD*) e)->house) * 0x21c + 0x1c8) |= 0x80000000;
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime(e + 0x52, 4, 0, 0);
			return;
		}
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime(e + 0x52, 0, 0x14, 0);
	}
	else {
		he_FreeAction(e);
	}
}
