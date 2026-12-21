/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern char str_NACHRICHTEN_FRIEDHOF_11[];

unsigned short gm_RandomMod(int);
void io_FormatTextBuffer(void*, int, int, int, void*, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x005978e0 */
/* ADDRESS: GOLDDE 0x005a9910 */
void he_NotifyHeimsuchung(void* subject, void* recipient, void* target)
{
	switch (main_GetLanguage()) {
	case 0:
	case 2:
		io_FormatTextBuffer(
			io_MessageFormatBuf,
			0x409b,
			gm_RandomMod(3) + 0x409c,
			((ENTITY_SLOT*) subject)->entity_index.u16,
			target,
			((ENTITY_SLOT*) subject)->entity_index.u16
		);
		break;
	case 1:
		io_FormatTextBuffer(
			io_MessageFormatBuf,
			0x409b,
			gm_RandomMod(3) + 0x409c,
			((ENTITY_SLOT*) subject)->entity_index.u16,
			(void*) ((ENTITY_SLOT*) subject)->entity_index.u16,
			(int) target
		);
		break;
	}
	he_PostEntityMessage(
		*(int*) ((char*) recipient + 4),
		-1,
		io_MessageFormatBuf,
		1,
		0x5fb,
		str_NACHRICHTEN_FRIEDHOF_11
	);
}
