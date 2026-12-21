#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char str_upgr_rathaus[];
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"

char* gm_FindPublicTreasury(int k);
void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void cm_SendCopyEntityData(char* msg);

/* Client dialog record setup: allocates the dialog object (gm_FindPublicTreasury(1)),
 * accepts only type 0xf records on channel 4, clears a 0x3e-dword stack record,
 * fills it with the entity position block (g_7f4c00..g_7f4c0c), the object id
 * and the open flag, then runs the cm_SendLogAction/cm_RequestCopyEntityData/cm_SendCopyEntityData chain
 * and returns 0x31. */
/* ADDRESS: GOLDTL 0x0049dc70 */
/* ADDRESS: GOLD 0x0049e230 */
/* ADDRESS: GOLDDETL 0x0048c6a0 */
/* ADDRESS: GOLDDE 0x0049e230 */
int ai_RunBuergermeisterRathaus(unsigned char* rec, unsigned char* obj, unsigned char* out)
{
	char msg[0xf8];
	char* dialog;

	dialog = gm_FindPublicTreasury(1);
	if (dialog == 0) {
		return 0;
	}
	if (rec[0x166] != 0xf) {
		return 0;
	}
	if (out[0] != 4 && *(int*) (obj + 0x10) != 0) {
		return 0;
	}
	memset(msg, 0, sizeof(msg));
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (rec + 4);
	msg[4] = 0x1e;
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (out + 4);
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
	*(int*) (msg + 0x58) = *(int*) (out + 4);
	cm_SendLogAction((char*) &str_upgr_rathaus);
	cm_RequestMoveCredits(
		-1,
		((OBJECT_INSTANCE*) dialog)->entity_id.s32,
		(*(char*) &gm_ActiveTownIndex),
		(gm_GetTypeProductValue(*(int*) (obj + 4)) * 0.3f)
	);
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd((char*) &str_upgr_rathaus);
	return 0x31;
}
