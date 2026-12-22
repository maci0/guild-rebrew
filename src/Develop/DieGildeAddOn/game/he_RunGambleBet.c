#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
unsigned short gm_RandomMod(int n);
int io_FormatTextBuffer(char* dst, int id, ...);
int he_PostEntityMessage(int id, int arg, char* text1, unsigned char flags, int value, char* text2);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
int he_FreeAction(char* entity);

/* ADDRESS: GOLDTL 0x00550be0 */
/* ADDRESS: GOLDDETL 0x00537010 */
/* ADDRESS: GOLDDE 0x005489b0 */
/* ADDRESS: GOLD 0x00548c00 */
void he_RunGambleBet(char* entity)
{
	char buf[0x418];

	if (((HE_ACTION_RECORD*) entity)->action_state == -2) {
		goto done;
	}
	if (((HE_ACTION_RECORD*) entity)->action_state != 0) {
		return;
	}
	if (((HE_ACTION_RECORD*) entity)->f_ac.u8[0] > 0) {
		((HE_ACTION_RECORD*) entity)->f_ac.u8[0] = ((HE_ACTION_RECORD*) entity)->f_ac.u8[0] - 1;
		return;
	}
	if ((double) (gm_RandomMod(0x100) & 0xffff) <
		(double) (((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].unk_07c[4]) * 0.5 + 64.0) {

		io_FormatTextBuffer(buf, 0x10b5, *(unsigned int*) (entity + 0xb0) * 2);
		he_PostEntityMessage(
			((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].entity_id,
			((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].entity_id,
			buf,
			0,
			0x5ff,
			0
		);
		cm_RequestMoveCredits(
			((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].entity_id,
			-1,
			gm_ActiveTownIndex,
			*(unsigned int*) (entity + 0xb0) * 2
		);
	}
	else {
		io_FormatTextBuffer(buf, 0x10b6, (int) (*(unsigned int*) (entity + 0xb0) * 0.5f));
		he_PostEntityMessage(
			((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].entity_id,
			((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].entity_id,
			buf,
			0,
			0x5ff,
			0
		);
		cm_RequestMoveCredits(
			((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) entity)->house].entity_id,
			-1,
			gm_ActiveTownIndex,
			(*(unsigned int*) (entity + 0xb0) * 0.5f)
		);
	}
done:
	he_FreeAction(entity);
}
