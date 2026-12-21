/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
extern char str_NACHRICHTEN_DOMIZIL_01[];

void io_FormatTextBuffer(void*, int, void*, void*, int);
void he_MessageBoxQuickjump(int, int, void*, int, int, int, int, int, void*);

/* ADDRESS: GOLD 0x5a9d80 */
/* ADDRESS: GOLDDETL 0x00597c00 */
/* ADDRESS: GOLD 0x005a9d80 */
/* ADDRESS: GOLDDE 0x005a9c30 */
void he_NotifyDomizil01(void* recipient, void* subject, void* targetObj, int recipeId)
{
	char t;

	t = *((char*) recipient + 2);
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(
			io_MessageFormatBuf,
			0x4077,
			(char*) subject + 0x30,
			(char*) subject + 0x40,
			2 * recipeId + 0x9a8
		);
		he_MessageBoxQuickjump(
			((ENTITY_SLOT*) recipient)->entity_id.s32,
			-1,
			io_MessageFormatBuf,
			0,
			0x5ec,
			*(int*) ((char*) ((ENTITY_SLOT*) subject)->home_building.s32 + 1),
			((OBJECT_INSTANCE*) targetObj)->entity_id.s32,
			0,
			str_NACHRICHTEN_DOMIZIL_01
		);
	}
}
