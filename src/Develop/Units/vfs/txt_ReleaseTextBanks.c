/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0042e2a0 */
/* ADDRESS: GOLDTL 0x0042d5f0 */
/* ADDRESS: GOLDDETL 0x00427590 */
/* ADDRESS: GOLDDE 0x0042e2a0 */
void txt_ReleaseTextBanks(void)
{
	int i;

	for (i = 0; i < 128; i++) {
		if (*(void**) (txt_TextBanks[i] + 0x68) != 0) {
			m_FreeTracked(*(void**) (txt_TextBanks[i] + 0x68));
			*(void**) (txt_TextBanks[i] + 0x68) = 0;
			memset(txt_TextBanks[i], 0, 0x74);
		}
	}
}
