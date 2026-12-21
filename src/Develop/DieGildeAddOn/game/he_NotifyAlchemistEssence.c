/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_NACHRICHTEN_DOMIZIL_03[];

void io_FormatTextBuffer(void*, int, void*, void*, int);
void he_MessageBoxQuickjump(int, int, void*, int, int, int, int, int, void*);

/* ADDRESS: GOLDDETL 0x00597b20 */
/* ADDRESS: GOLDDE 0x005a9b50 */
void he_NotifyAlchemistEssence(ENTITY_SLOT* slot, ENTITY_SLOT* actor, OBJECT_INSTANCE* building, int essenceId)
{
	char t;

	t = slot->entity_state.c;
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(
			io_MessageFormatBuf,
			0x4074,
			(char*) actor + 0x30,
			(char*) actor + 0x40,
			essenceId + 0x4172
		);
		he_MessageBoxQuickjump(
			slot->entity_id.s32,
			-1,
			io_MessageFormatBuf,
			0,
			0x5ec,
			*(int*) ((char*) actor->home_building.s32 + 1),
			building->entity_id.s32,
			0,
			str_NACHRICHTEN_DOMIZIL_03
		);
	}
}
