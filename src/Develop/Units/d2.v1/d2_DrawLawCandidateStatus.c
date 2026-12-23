/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */
void d2_SetForm(int, int);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
int io_AppendText(char*, ...);

/* ADDRESS: GOLD 0x005bd3a0 */
/* ADDRESS: GOLDDETL 0x005ab080 */
/* ADDRESS: GOLDDE 0x005bd250 */
void d2_DrawLawCandidateStatus(int* o)
{
	GM_LAW_ENTRY info;
	int i;

	if (o[0] != -1) {
		if (gm_GetLawEntry(o[5], &info) != 0 && info.value != 0 && info.severity != 0) {
			d2_SetForm(o[0], o[1]);
			for (i = 0; i < info.severity; i++) {
				d2_AddElementToWindow(5 + i * 16, 5, 0x526, d2_CurrentWindowId);
			}
		}
		if (o[4] <= 4) {
			d2_SetForm(o[0], o[2]);
			io_AppendText("$C$Z%s", o[4] + 0x16b7);
			d2_SetForm(o[0], o[3]);
			d2_DrawSkillBar(0, 6, (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], o[4], 0x4df);
		}
	}
}
