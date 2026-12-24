/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern const int he_GraveSlotTextIds[];
extern char str_empty[];

void io_FormatTextBuffer(void*, int, int, int, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00597850 */
/* ADDRESS: GOLDDE 0x005a9880 */
void he_NotifyStorageTransfer(void* entity, void* otherEntity, int count, int tableIndex)
{
	char t;

	t = *((char*) entity + 2);
	if (t == 6 || t == 7) {
		switch (main_GetLanguage()) {
		case 0:
		case 2:
			io_FormatTextBuffer(
				io_MessageFormatBuf,
				0x4150,
				((ENTITY_SLOT*) otherEntity)->entity_index.u16,
				count,
				he_GraveSlotTextIds[tableIndex]
			);
			break;
		case 1:
			io_FormatTextBuffer(
				io_MessageFormatBuf,
				0x4150,
				((ENTITY_SLOT*) otherEntity)->entity_index.u16,
				he_GraveSlotTextIds[tableIndex],
				count
			);
			break;
		}
		he_PostEntityMessage(((ENTITY_SLOT*) entity)->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fc, str_empty);
	}
}
