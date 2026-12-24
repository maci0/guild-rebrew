/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern const char he_GraveSlotTextIds[];
extern char str_empty[];

void io_FormatTextBuffer(void*, int, int, int, int, int, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

#if defined(REBREW_GOLD)
#define GRAVE_LABEL str_empty
#define GRAVE_ACTION_NAME(i) (((int*) he_GraveSlotTextIds)[i])
#else
#define GRAVE_LABEL str_empty
#define GRAVE_ACTION_NAME(i) (*(int*) ((int) &he_GraveSlotTextIds + (i) * 4))
#endif

/* ADDRESS: GOLDDETL 0x005977b0 */
/* ADDRESS: GOLD 0x005a9930 */
/* ADDRESS: GOLDDE 0x005a97e0 */
void he_NotifyFriedhofEvent0x414f(void* entity, void* otherEntity, int targetPtr, int actionKind, int amount, int bonus)
{
	char t;

	t = ((ENTITY_SLOT*) entity)->entity_state.c;
	if (t == 6 || t == 7) {
		switch (main_GetLanguage()) {
		case 0:
		case 2:
			io_FormatTextBuffer(
				io_MessageFormatBuf,
				0x414f,
				((ENTITY_SLOT*) otherEntity)->entity_index.u16,
				targetPtr,
				GRAVE_ACTION_NAME(actionKind),
				amount,
				bonus
			);
			break;
		case 1:
			io_FormatTextBuffer(
				io_MessageFormatBuf,
				0x414f,
				((ENTITY_SLOT*) otherEntity)->entity_index.u16,
				GRAVE_ACTION_NAME(actionKind),
				targetPtr,
				amount,
				bonus
			);
			break;
		}
		he_PostEntityMessage(((ENTITY_SLOT*) entity)->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fc, GRAVE_LABEL);
	}
}
