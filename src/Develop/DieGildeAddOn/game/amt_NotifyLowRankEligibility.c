/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
char str_fmt_s_dollar_A[] = "%s$A";
extern char str_fmt_s_dollar_A[];

/* clang-format off */
#include <string.h>
/* clang-format on */

int amt_SelectOfficeCandidates(void*, int, void*);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x004d8ab0 */
/* ADDRESS: GOLDDE 0x004ea8e0 */
void amt_NotifyLowRankEligibility(ENTITY_SLOT* entity)
{
	char items[0x48];
	char buf[0x800];
	int n;
	int i;

	if (entity->is_active.u8 < 2) {
		return;
	}
	n = amt_SelectOfficeCandidates(entity, 6, items);
	if (n == 0) {
		return;
	}
	memset(buf, 0, 0x800);
	io_FormatTextBuffer(buf, 0x13ac);
	if (n > 0) {
		for (i = 0; i < n; i++) {
			io_FormatTextBuffer(buf + strlen(buf), (int) str_fmt_s_dollar_A, *(int*) (items + i * 0xc) + 0x253);
		}
	}
	he_PostEntityMessage(entity->entity_id.s32, -1, buf, 1, 0x5ec, (void*) 0);
}
