#include "Develop/DieGildeAddOn/game/ch_character_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004029c0 */
/* ADDRESS: GOLDDE 0x004029c0 */
void* ch_Create(void)
{
	int i = 0;
	void* p;

	p = m_alloc(0x244, "ch:Create:Character");
	memset(p, 0, 0x244);
	if (ch_CharacterSlots[i] != 0) {
		while (i < 0x300 && ch_CharacterSlots[++i] != 0) {
		}
	}
	if (i < 0x300) {
		ch_CharacterSlots[i] = p;
		((CH_CHARACTER_RECORD*) p)->f_0 = i;
		return p;
	}
	m_FreeTracked(p);
	ReportMessage("ch_Create:Too many characters!");
	return 0;
}
#else
/* ADDRESS: GOLDTL 0x00403200 */
/* ADDRESS: GOLDDETL 0x00402730 */
void* ch_Create(void)
{
	int i = 0;
	void* p;

	p = m_alloc(0x244, "ch:Create:Character");
	memset(p, 0, 0x244);
	if (ch_CharacterSlots[i] != 0) {
		while (i < 0x300 && ch_CharacterSlots[++i] != 0) {
		}
	}
	if (i < 0x300) {
		ch_CharacterSlots[i] = p;
		((CH_CHARACTER_RECORD*) p)->f_0 = i;
		return p;
	}
	m_FreeTracked(p);
	ReportMessage("ch_Create:Too many characters!");
	return 0;
}
#endif
