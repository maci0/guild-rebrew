/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_NACHRICHTEN_DOMIZIL_03[];

void io_FormatTextBuffer(void*, int, void*, void*, int);
void he_MessageBoxQuickjump(int, int, void*, int, int, int, int, int, void*);

/* ADDRESS: GOLD 0x5a9d10 */
/* ADDRESS: GOLDDETL 0x00597b90 */
/* ADDRESS: GOLD 0x005a9d10 */
/* ADDRESS: GOLDDE 0x005a9bc0 */
void he_NotifyDomizil03(ENTITY_SLOT* recipient, ENTITY_SLOT* subject, OBJECT_INSTANCE* targetObj, int recipeId)
{
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(
			io_MessageFormatBuf,
			0x4075,
			(char*) subject + 0x30,
			(char*) subject + 0x40,
			2 * recipeId + 0x9a8
		);
		he_MessageBoxQuickjump(
			recipient->entity_id.s32,
			-1,
			io_MessageFormatBuf,
			0,
			0x5ec,
			*(int*) ((char*) subject->home_building.s32 + 1),
			targetObj->entity_id.s32,
			0,
			str_NACHRICHTEN_DOMIZIL_03
		);
	}
}
