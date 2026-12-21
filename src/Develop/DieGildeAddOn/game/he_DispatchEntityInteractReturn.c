/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
extern char str_locations_friedhof_schlag_FRIEDHOF_esc[];

void cm_RequestCopyEntityData(int, int, int, int);

/* ADDRESS: GOLDDETL 0x00574ce0 */
/* ADDRESS: GOLDDE 0x005867c0 */
void he_DispatchEntityInteractReturn(void)
{
	char* r;

	if (sv_HoveredCharacter != 0 && (sv_HoveredCharacter[0x1b4] & 1) && io_LeftButtonClicked != 0) {
		he_SetEntityScriptFlag(sv_HoveredCharacter, 0);
		cm_RequestCopyEntityData(
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
			*(int*) (sv_HoveredCharacter + 4),
			-5,
			0
		);
		r = ch_AttachEntityGfxScript(sv_HoveredCharacter, str_locations_friedhof_schlag_FRIEDHOF_esc);
		if (r != 0) {
			*(int*) (r + 0xc8c) = 1;
		}
	}
}
