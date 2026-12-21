#include "Develop/DieGildeAddOn/command/cm_block_character_cmd.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* game_data.h declares this for the other clients only. */
#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void main_ExitToFrameHandler(int);
void amt_ReleaseEntityOffices(char*, int);

/* ADDRESS: GOLD 0x004ccb10 */
/* ADDRESS: GOLDTL 0x004cd690 */
/* ADDRESS: GOLDDETL 0x004bae70 */
/* ADDRESS: GOLDDE 0x004ccb10 */
int cm_ExBlockCharacter(CM_BLOCK_CHARACTER_CMD* command, char* result)
{
	ENTITY_SLOT* entity_slot;
	int updated_stamina;

	entity_slot = gm_LookupEntityRecordById(command->entity_id);
	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	if (entity_slot == 0) {
		return 1;
	}
	updated_stamina = entity_slot->f_1b1.u8 + command->stamina_delta;
	entity_slot->f_1b1.u8 = MIN(MAX(updated_stamina, 0), 0xff);
	entity_slot->f_1b1.u8 = MAX(0, entity_slot->f_1b1.u8);
	if (entity_slot->entity_index.u16 == gm_LocalPlayerSlot && gm_InWorldHud != 0 && entity_slot->f_1b1.u8 > 0) {
		main_ExitToFrameHandler((int) d2_RunWorldHudLoop);
	}
	amt_ReleaseEntityOffices((char*) entity_slot, command->vacate_offices);
	if (result != 0) {
		result[0] = 1;
	}
	return 0;
}
